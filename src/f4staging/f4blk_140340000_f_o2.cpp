// src/f4staging/f4blk_140340000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14034f010
namespace f4m_14034f010 {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class BGSZoomData
{
public:
    char m_pad[0x38];
    TESForm* imageSpaceModifier;  // +0x38
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* zoomData;  // +0x90
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "pgZoomDataImageSpace" weapon instance property (the string sits next to it in the property table).
bool GetWeaponZoomDataImageSpaceProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    TESForm* imageSpace = data->zoomData ? data->zoomData->imageSpaceModifier : 0;
    value->SetInt(imageSpace ? imageSpace->formID : 0);
    return true;
}
}   // namespace f4m_14034f010

// @f4 0x14034f050
namespace f4m_14034f050 {
void FUN_140138fc0();

void FUN_14034f050(void)
{
    FUN_140138fc0();
    return;
}
}   // namespace f4m_14034f050

// @f4 0x14034f060
namespace f4m_14034f060 {
void FUN_140139080();

void FUN_14034f060(void)
{
    FUN_140139080();
    return;
}
}   // namespace f4m_14034f060

// @f4 0x14034f070
namespace f4m_14034f070 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct AimModel
{
    const void* const* vtable;
    void* sourceFiles;
    uint32_t formFlags;

    bool IsRegistered() const
    {
        return (static_cast<uint8_t>(formFlags >> 14) & 1) != 0;
    }

    void SetFormIdentifier(uint32_t identifier, bool update)
    {
        typedef void (*SetIdentifier)(AimModel*, uint32_t, bool);
        const size_t setIdentifierSlot = 65;
        reinterpret_cast<SetIdentifier>(vtable[setIdentifierSlot])(this, identifier, update);
    }
};

AimModel* FUN_1402e4940(void* storage);
AimModel* FUN_1402e49e0(void* storage, const AimModel* source);
void FUN_140153f00(AimModel* model);

inline void* AllocateAimModel()
{
    const size_t aimModelSize = 0x60;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, aimModelSize, 0, false);
}

struct WeaponAimData
{
    AimModel* FUN_14034f070();

    AimModel*& Model()
    {
        const size_t modelOffset = 0x88;
        uint8_t* fields = reinterpret_cast<uint8_t*>(this);
        return *reinterpret_cast<AimModel**>(fields + modelOffset);
    }
};

AimModel* WeaponAimData::FUN_14034f070()
{
    if (!Model())
    {
        void* storage = AllocateAimModel();
        Model() = storage ? FUN_1402e4940(storage) : 0;
    }
    else if (!Model()->IsRegistered())
    {
        void* storage = AllocateAimModel();
        Model() = storage ? FUN_1402e49e0(storage, Model()) : 0;
    }
    FUN_140153f00(Model());
    Model()->SetFormIdentifier(0, true);
    return Model();
}
}   // namespace f4m_14034f070

// @f4 0x14034f160
namespace f4m_14034f160 {
struct MemoryManager14034f160;
extern MemoryManager14034f160 DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager14034f160* pool, int* initFlag);
void* FUN_141b0efd0(MemoryManager14034f160* pool, size_t size, uint32_t alignment, bool aligned);

namespace TESObjectWEAP {
struct RangedData {
    void* ptr00;
    uint32_t dword08;
    uint32_t dword0C;
    uint32_t dword10;
    uint32_t dword14;
    uint32_t dword18;
    uint32_t dword1C;
    uint64_t qword20;
    uint32_t dword28;
    uint8_t byte2C;
    uint8_t pad2D[3];
};

struct InstanceData {
    uint8_t pad00[0x98];
    RangedData* pRangedData;
};
}

namespace WeaponProperties {
namespace {

// src: PC_PDB_2019 0x14034f160
TESObjectWEAP::RangedData* GetOrCreateRangedData(TESObjectWEAP::InstanceData& arData)
{
    TESObjectWEAP::RangedData* result = arData.pRangedData;
    if (!result) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        result = static_cast<TESObjectWEAP::RangedData*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
        if (result) {
            result->ptr00 = nullptr;
            result->dword08 = 0;
            result->dword0C = 0x3f000000;
            result->dword10 = 0x3f800000;
            result->dword14 = 0x3ea8f5c3;
            result->dword18 = 0;
            result->dword1C = 0;
            result->qword20 = 0x3e800000;
            result->dword28 = 0;
            result->byte2C = 1;
        } else {
            result = nullptr;
        }
        arData.pRangedData = result;
    }
    return result;
}

}
}
}   // namespace f4m_14034f160

// @f4 0x14034f200
namespace f4m_14034f200 {
class TESForm
{
public:
    char m_pad[0x1a];
    unsigned char formType;  // +0x1a
};

class BGSProjectile : public TESForm
{
public:
    enum { kTypeID = 0x33 };  // PROJ
};

struct WeaponFiringData
{
    BGSProjectile* overrideProjectile;  // +0x00
};

class TBO_InstanceData;
class TESObjectWEAP;

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// Returns the instance's own firing data, cloning the shared one first when needed.
WeaponFiringData* FUN_14034f160(TBO_InstanceData* data) throw();

// src: reasoned name. Setter of the "ppOverrideProjectile" weapon instance property (the string sits next to it
// in the property table): a form value can only be set; anything but a projectile clears it.
void SetWeaponOverrideProjectileProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    WeaponFiringData* firingData = FUN_14034f160(data);
    if (firingData && !(mod->operationFlags & 0x1800))
    {
        TESForm* form = mod->value.form;
        firingData->overrideProjectile = (form && form->formType == BGSProjectile::kTypeID) ? static_cast<BGSProjectile*>(form) : 0;
    }
}
}   // namespace f4m_14034f200

// @f4 0x14034f240
namespace f4m_14034f240 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xc8];
    float speed;  // +0xc8
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Setter of the "fspeed" weapon instance property (the string sits next to it in
// the property table): mods the speed, using the base object's own speed for multiplied mods.
void FUN_14034f240(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseSpeed;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseSpeed = baseObject->GetBaseInstanceData()->speed;
    else
        baseSpeed = 0.0f;
    data->speed = FUN_1402fbc50(mod, data->speed, baseSpeed, rank);
}
}   // namespace f4m_14034f240

// @f4 0x14034f2d0
namespace f4m_14034f2d0 {
class TBO_InstanceData
{
public:
    char m_pad[0xc8];
    float speed;  // +0xc8
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// Getter of the "fspeed" weapon instance property (the string sits next to it in the property table).
bool FUN_14034f2d0(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->speed);
    return true;
}
}   // namespace f4m_14034f2d0

// @f4 0x14034f2f0
namespace f4m_14034f2f0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xc4];
    float reloadSpeed;  // +0xc4
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fReloadSpeed" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponReloadSpeedProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->reloadSpeed;
    else
        baseObjectValue = 0.0f;
    data->reloadSpeed = FUN_1402fbc50(mod, data->reloadSpeed, baseObjectValue, rank);
}
}   // namespace f4m_14034f2f0

// @f4 0x14034f380
namespace f4m_14034f380 {
class TBO_InstanceData
{
public:
    char m_pad[0xc4];
    float reloadSpeed;  // +0xc4
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fReloadSpeed" weapon instance property (the string sits next to it in the property table).
bool GetWeaponReloadSpeedProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->reloadSpeed);
    return true;
}
}   // namespace f4m_14034f380

// @f4 0x14034f3a0
namespace f4m_14034f3a0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xcc];
    float reach;  // +0xcc
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Setter of the "freach" weapon instance property (the string sits next to it in
// the property table): mods the reach, using the base object's own reach for multiplied mods.
void FUN_14034f3a0(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseReach;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseReach = baseObject->GetBaseInstanceData()->reach;
    else
        baseReach = 0.0f;
    data->reach = FUN_1402fbc50(mod, data->reach, baseReach, rank);
}
}   // namespace f4m_14034f3a0

// @f4 0x14034f430
namespace f4m_14034f430 {
class TBO_InstanceData
{
public:
    char m_pad[0xcc];
    float reach;  // +0xcc
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// Getter of the "freach" weapon instance property (the string sits next to it in the property table).
bool FUN_14034f430(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->reach);
    return true;
}
}   // namespace f4m_14034f430

// @f4 0x14034f450
namespace f4m_14034f450 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xd0];
    float minRange;  // +0xd0
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Setter of the "fminrange" weapon instance property (the string sits next to it in
// the property table): mods the minimum range, using the base object's own minimum range for multiplied mods.
void FUN_14034f450(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseMinRange;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseMinRange = baseObject->GetBaseInstanceData()->minRange;
    else
        baseMinRange = 0.0f;
    data->minRange = FUN_1402fbc50(mod, data->minRange, baseMinRange, rank);
}
}   // namespace f4m_14034f450

// @f4 0x14034f4e0
namespace f4m_14034f4e0 {
class TBO_InstanceData
{
public:
    char m_pad[0xd0];
    float minRange;  // +0xd0
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// Getter of the "fminrange" weapon instance property (the string sits next to it in the property table).
bool FUN_14034f4e0(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->minRange);
    return true;
}
}   // namespace f4m_14034f4e0

// @f4 0x14034f500
namespace f4m_14034f500 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xd4];
    float maxRange;  // +0xd4
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Setter of the "fmaxrange" weapon instance property (the string sits next to it in
// the property table): mods the maximum range, using the base object's own maximum range for multiplied mods.
void FUN_14034f500(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseMaxRange;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseMaxRange = baseObject->GetBaseInstanceData()->maxRange;
    else
        baseMaxRange = 0.0f;
    data->maxRange = FUN_1402fbc50(mod, data->maxRange, baseMaxRange, rank);
}
}   // namespace f4m_14034f500

// @f4 0x14034f590
namespace f4m_14034f590 {
class TBO_InstanceData
{
public:
    char m_pad[0xd4];
    float maxRange;  // +0xd4
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fmaxrange" weapon instance property (the string sits next to it in the property table).
bool GetWeaponMaxRangeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->maxRange);
    return true;
}
}   // namespace f4m_14034f590

// @f4 0x14034f5b0
namespace f4m_14034f5b0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xd8];
    float attackDelaySec;  // +0xd8
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fattackDelaySec" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponAttackDelaySecProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->attackDelaySec;
    else
        baseObjectValue = 0.0f;
    data->attackDelaySec = FUN_1402fbc50(mod, data->attackDelaySec, baseObjectValue, rank);
}
}   // namespace f4m_14034f5b0

// @f4 0x14034f640
namespace f4m_14034f640 {
class TBO_InstanceData
{
public:
    char m_pad[0xd8];
    float attackDelaySec;  // +0xd8
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fattackDelaySec" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackDelaySecProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->attackDelaySec);
    return true;
}
}   // namespace f4m_14034f640

// @f4 0x14034f660
namespace f4m_14034f660 {
extern "C" float FUN_1402fbc50(void* a, float b, float c, uint8_t d);

struct FUN_14034f660_Struct {
    uint8_t unk00[0xdc];
    float unkdc;
};

struct FUN_14034f660_Sub {
    uint8_t unk00[0xdc];
    float unkdc;
};

struct FUN_14034f660_Vtbl {
    uint8_t unk00[0x2b8];
    FUN_14034f660_Sub* (__fastcall* func2b8)(void*);
};

struct FUN_14034f660_Obj {
    FUN_14034f660_Vtbl* vtable;
};

extern "C" void FUN_14034f660(FUN_14034f660_Struct* self, void* param_rdx, FUN_14034f660_Obj* param_r8, uint8_t param_r9b)
{
    float xmm2;
    if (param_r8 != nullptr) {
        FUN_14034f660_Sub* result = param_r8->vtable->func2b8(param_r8);
        if (result != nullptr) {
            FUN_14034f660_Sub* result2 = param_r8->vtable->func2b8(param_r8);
            xmm2 = result2->unkdc;
        } else {
            xmm2 = 0.0f;
        }
    } else {
        xmm2 = 0.0f;
    }
    float xmm1 = self->unkdc;
    float xmm0 = FUN_1402fbc50(param_rdx, xmm1, xmm2, param_r9b);
    self->unkdc = xmm0;
}
}   // namespace f4m_14034f660

// @f4 0x14034f710
namespace f4m_14034f710 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xe0];
    float outOfRangeDamageMult;  // +0xe0
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "foutofrangedamagemult" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponOutOfRangeDamageMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->outOfRangeDamageMult;
    else
        baseObjectValue = 0.0f;
    data->outOfRangeDamageMult = FUN_1402fbc50(mod, data->outOfRangeDamageMult, baseObjectValue, rank);
}
}   // namespace f4m_14034f710

// @f4 0x14034f7a0
namespace f4m_14034f7a0 {
class TBO_InstanceData
{
public:
    char m_pad[0xe0];
    float outOfRangeDamageMult;  // +0xe0
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "foutofrangedamagemult" weapon instance property (the string sits next to it in the property table).
bool GetWeaponOutOfRangeDamageMultProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->outOfRangeDamageMult);
    return true;
}
}   // namespace f4m_14034f7a0

// @f4 0x14034f7c0
namespace f4m_14034f7c0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xe4];
    float secondaryDamage;  // +0xe4
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fsecondarydamage" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponSecondaryDamageProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->secondaryDamage;
    else
        baseObjectValue = 0.0f;
    data->secondaryDamage = FUN_1402fbc50(mod, data->secondaryDamage, baseObjectValue, rank);
}
}   // namespace f4m_14034f7c0

// @f4 0x14034f850
namespace f4m_14034f850 {
class TBO_InstanceData
{
public:
    char m_pad[0xe4];
    float secondaryDamage;  // +0xe4
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fsecondarydamage" weapon instance property (the string sits next to it in the property table).
bool GetWeaponSecondaryDamageProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->secondaryDamage);
    return true;
}
}   // namespace f4m_14034f850

// @f4 0x14034f870
namespace f4m_14034f870 {
struct PropertyModifier;

struct WeaponInstance
{
    const void* methods;
    uint32_t referenceCount;
    const void* attackSound;
    const void* firstPersonAttackSound;
    const void* attackLoopSound;
    const void* failedAttackSound;
    const void* idleSound;
    const void* equipSound;
    const void* unequipSound;
    const void* fastEquipSound;
    const void* bashData;
    const void* impactData;
    const void* npcAmmoList;
    const void* ammo;
    const void* equipSlot;
    const void* spellEffect;
    const void* keywords;
    const void* aimModel;
    const void* zoomData;
    const void* rangedData;
    const void* enchantments;
    const void* materialSwaps;
    const void* damageTypes;
    const void* actorValues;
    float attackTime;
    float reloadSpeed;
    float speed;
    float reach;
    float minimumRange;
    float maximumRange;
    float attackDelay;
    float weaponDamageMultiplier;
    float distantDamageMultiplier;
    float secondaryDamage;
    float criticalChargeBonus;
};

struct WeaponTemplate
{
    typedef const WeaponInstance* (*GetInstanceMethod)(const WeaponTemplate* weapon);

    const WeaponInstance* GetBaseInstance() const
    {
        return reinterpret_cast<GetInstanceMethod>(methods[0x57])(this);
    }

    const void* const* methods;
};

float FUN_1402fbc50(const PropertyModifier* modifier, float current, float base,
                    uint8_t rank);

void FUN_14034f870(WeaponInstance* weapon, const PropertyModifier* modifier,
                   const WeaponTemplate* baseWeapon, uint8_t rank)
{
    const float baseBonus = baseWeapon && baseWeapon->GetBaseInstance()
        ? baseWeapon->GetBaseInstance()->criticalChargeBonus : 0.0f;
    weapon->criticalChargeBonus =
        FUN_1402fbc50(modifier, weapon->criticalChargeBonus, baseBonus, rank);
}
}   // namespace f4m_14034f870

// @f4 0x14034f900
namespace f4m_14034f900 {
class TBO_InstanceData
{
public:
    char m_pad[0xe8];
    float criticalChargeBonus;  // +0xe8
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fcriticalchargebonus" weapon instance property (the string sits next to it in the property table).
bool GetWeaponCriticalChargeBonusProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->criticalChargeBonus);
    return true;
}
}   // namespace f4m_14034f900

// @f4 0x14034f920
namespace f4m_14034f920 {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x118];
    int hitBehavior;  // +0x118
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
    } value;
    float value2;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "ehhitbehavior" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponHitBehaviorProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->hitBehavior = mod->value.i;
}
}   // namespace f4m_14034f920

// @f4 0x14034f940
namespace f4m_14034f940 {
class TBO_InstanceData
{
public:
    char m_pad[0x118];
    int hitBehavior;  // +0x118
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "ehhitbehavior" weapon instance property (the string sits next to it in the property table).
bool GetWeaponHitBehaviorProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->hitBehavior);
    return true;
}
}   // namespace f4m_14034f940

// @f4 0x14034f960
namespace f4m_14034f960 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0x134];
    unsigned short rank;  // +0x134
};

class BGSModPropertyMod;

// Applies one property mod to an unsigned short value (set, multiply-add or add, scaled by rank).
unsigned short FUN_1402fbcc0(const BGSModPropertyMod* mod, unsigned short value, unsigned short baseValue, unsigned char modRank);

// src: reasoned name. Setter of the "irank" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponRankProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char modRank)
{
    unsigned short baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->rank;
    else
        baseObjectValue = 0;
    data->rank = FUN_1402fbcc0(mod, data->rank, baseObjectValue, modRank);
}
}   // namespace f4m_14034f960

// @f4 0x14034f9f0
namespace f4m_14034f9f0 {
class TBO_InstanceData
{
public:
    char m_pad[0x134];
    unsigned short rank;  // +0x134
};

// A typed property value: type 0 holds a float, type 1 an int.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        float f;
        int i;
        void* p;
    };
};

// src: reasoned name. Getter of the "irank" weapon instance property (the string sits next to it in the property table).
bool GetWeaponRankProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->rank);
    return true;
}
}   // namespace f4m_14034f9f0

// @f4 0x14034fa10
namespace f4m_14034fa10 {
struct FormWithInstanceData;
struct InstanceDataContext;

struct FormInstanceDispatch
{
    void (*formOperations[87])();
    FormWithInstanceData* (*getInstanceData)(FormWithInstanceData* form);
};

struct FormWithInstanceData
{
    const FormInstanceDispatch* dispatch;
    uint8_t formState[0x128];
    uint16_t instanceFlags;

    FormWithInstanceData* GetInstanceData()
    {
        return dispatch->getInstanceData(this);
    }
};

uint16_t FUN_1402fbcc0(InstanceDataContext* context, uint16_t currentFlags,
                      uint16_t sourceFlags, bool useOverride);

void FUN_14034fa10(FormWithInstanceData* target, InstanceDataContext* context,
                   FormWithInstanceData* source, bool useOverride)
{
    uint16_t sourceFlags;
    if (source && source->GetInstanceData())
    {
        sourceFlags = source->GetInstanceData()->instanceFlags;
    }
    else
    {
        sourceFlags = 0;
    }
    target->instanceFlags = FUN_1402fbcc0(context, target->instanceFlags, sourceFlags, useOverride);
}
}   // namespace f4m_14034fa10

// @f4 0x14034faa0
namespace f4m_14034faa0 {
class TBO_InstanceData
{
public:
    char m_pad[0x130];
    unsigned short ammoCapacity;  // +0x130
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "iammocapacity" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAmmoCapacityProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->ammoCapacity);
    return true;
}
}   // namespace f4m_14034faa0

// @f4 0x14034fac0
namespace f4m_14034fac0 {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0x104];
    float criticalDamageMult;  // +0x104
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float FUN_1402fbc50(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fcriticaldamagemult" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponCriticalDamageMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->criticalDamageMult;
    else
        baseObjectValue = 0.0f;
    data->criticalDamageMult = FUN_1402fbc50(mod, data->criticalDamageMult, baseObjectValue, rank);
}
}   // namespace f4m_14034fac0

// @f4 0x14034fb50
namespace f4m_14034fb50 {
class TBO_InstanceData
{
public:
    char m_pad[0x104];
    float criticalDamageMult;  // +0x104
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fcriticaldamagemult" weapon instance property (the string sits next to it in the property table).
bool GetWeaponCriticalDamageMultProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->criticalDamageMult);
    return true;
}
}   // namespace f4m_14034fb50

// @f4 0x14034fb70
namespace f4m_14034fb70 {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x137];
    signed char weaponType;  // +0x137
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
    } value;
    float value2;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "ewtype" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponTypeProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->weaponType = (signed char)mod->value.i;
}
}   // namespace f4m_14034fb70

// @f4 0x14034fb90
namespace f4m_14034fb90 {
class TBO_InstanceData
{
public:
    char m_pad[0x137];
    signed char weaponType;  // +0x137
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "ewtype" weapon instance property (the string sits next to it in the property table).
bool GetWeaponTypeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->weaponType);
    return true;
}
}   // namespace f4m_14034fb90

// @f4 0x14034fbb0
namespace f4m_14034fbb0 {
class TESBoundObject;
class BGSModPropertyMod;

class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 0 = player only
};

// Applies one property mod to a bool value.
bool FUN_1402fbdb0(const BGSModPropertyMod* mod, bool value, bool baseValue);

// src: reasoned name. Setter of the "bplayeronly" weapon instance property (the string sits next to it
// in the property table): applies the mod to the player-only flag.
void SetWeaponPlayerOnlyProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (FUN_1402fbdb0(mod, (data->flags & 1) != 0, false))
        data->flags |= 1;
    else
        data->flags &= ~1u;
}
}   // namespace f4m_14034fbb0

// @f4 0x14034fc00
namespace f4m_14034fc00 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 0 = player only
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bplayeronly" weapon instance property (the string sits next to it in the property table).
bool GetWeaponPlayerOnlyProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((bool)(data->flags & 1));
    return true;
}
}   // namespace f4m_14034fc00

// @f4 0x14034fc20
namespace f4m_14034fc20 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_14034fc20(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 1;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fc20

// @f4 0x14034fc70
namespace f4m_14034fc70 {
struct FUN_14034fc70_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    uint32_t value; // 0x08
};

// Reasoned: reports bit 1 of the flags at 0x110 as a kind-1 result.
struct FUN_14034fc70_Object
{
    bool FUN_14034fc70(FUN_14034fc70_Result* result) const;

    uint8_t  unk000[0x110];
    uint32_t flags; // 0x110
};

bool FUN_14034fc70_Object::FUN_14034fc70(FUN_14034fc70_Result* result) const
{
    uint32_t f = flags;
    result->kind = 1;
    result->value = (f >> 1) & 1;
    return true;
}
}   // namespace f4m_14034fc70

// @f4 0x14034fc90
namespace f4m_14034fc90 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_14034fc90(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 2;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fc90

// @f4 0x14034fd00
namespace f4m_14034fd00 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_14034fd00(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 3;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fd00

// @f4 0x14034fd50
namespace f4m_14034fd50 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 3 = charging reload
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bchargingreload" weapon instance property (the string sits next to it in the property table).
bool GetWeaponChargingReloadProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 8) != 0);
    return true;
}
}   // namespace f4m_14034fd50

// @f4 0x14034fd70
namespace f4m_14034fd70 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_14034fd70(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 9;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fd70

// @f4 0x14034fdc0
namespace f4m_14034fdc0 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 9 = charging-attack
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bChargingAttack" weapon instance property (the string sits next to it in the property table).
bool GetWeaponChargingAttackProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x200) != 0);
    return true;
}
}   // namespace f4m_14034fdc0

// @f4 0x14034fde0
namespace f4m_14034fde0 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_14034fde0(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 4;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fde0

// @f4 0x14034fe30
namespace f4m_14034fe30 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 4 = minor crime
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bminorcrime" weapon instance property (the string sits next to it in the property table).
bool GetWeaponMinorCrimeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x10) != 0);
    return true;
}
}   // namespace f4m_14034fe30

// @f4 0x14034fe50
namespace f4m_14034fe50 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_14034fe50(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 5;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fe50

// @f4 0x14034fea0
namespace f4m_14034fea0 {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 5 = fixed range
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bfixedrange" weapon instance property (the string sits next to it in the property table).
bool GetWeaponFixedRangeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x20) != 0);
    return true;
}
}   // namespace f4m_14034fea0

// @f4 0x14034fec0
namespace f4m_14034fec0 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_14034fec0(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 6;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034fec0

// @f4 0x14034ff30
namespace f4m_14034ff30 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_14034ff30(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 7;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034ff30

// @f4 0x14034ffa0
namespace f4m_14034ffa0 {
extern bool FUN_1402fbdb0(void* stream, bool value, unsigned int mode, void* context);

void FUN_14034ffa0(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 8;
    if (FUN_1402fbdb0(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace f4m_14034ffa0

// @f4 0x14034fff0
namespace f4m_14034fff0 {
struct Target_14034fff0 {
    uint8_t unk00[0x110];
    uint32_t val110;
};

extern "C" uint8_t FUN_14034fff0(Target_14034fff0* rcx, uint32_t* rdx)
{
    uint32_t val = rcx->val110;
    rdx[0] = 1;
    rdx[2] = (val >> 8) & 1;
    return 1;
}
}   // namespace f4m_14034fff0
